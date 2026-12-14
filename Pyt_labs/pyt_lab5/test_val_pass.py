from password import validate_password
import pytest


@pytest.mark.parametrize("passwords, right_type", [

    (True, TypeError),
    (False, TypeError),
    (None, TypeError),
    (123, TypeError),
    (134.25, TypeError),
    (['asdhjgS5re', 'syyut6'], TypeError),
])
def test_validate_password(passwords, right_type):
    with pytest.raises(TypeError):
        assert validate_password(passwords) == right_type, \
            f"Входной пароль {passwords} ожидалось {right_type}"


@pytest.mark.parametrize("no_upper_pass, right_var", [
    ("hgdjsfgfdas5746", False),
    ("fghfhgf54", False),
    ("1562", False)
])
def test_upper_password(no_upper_pass, right_var):
    assert validate_password(no_upper_pass) == right_var, \
        f"Входной пароль {no_upper_pass} ожидалось {right_var}"

@pytest.mark.parametrize("short_pass, right_sh_var", [
    ("", False),
    ("576", False),
    ("Alf1", False),
    ("rteqw", False)
])
def test_short_pass(short_pass, right_sh_var):
    assert validate_password(short_pass) == right_sh_var, \
        f"Входной пароль {short_pass} ожидалось {right_sh_var}"

@pytest.mark.parametrize("no_nums_pass, right_num_var", [
    ("Aiadgjhsf", False),
    ("aifjhfdvsgasfg", False)
])
def test_mun_pass(no_nums_pass, right_num_var):
    assert validate_password(no_nums_pass) == right_num_var, \
        f"Входной пароль {no_nums_pass} ожидалось {right_num_var}"

@pytest.mark.parametrize("right_pass, right", [
    ('Aytg98jh', True),
    ('jhgjHghg67', True),
    ('DTuyijhgsa76', True),
    ('jhgGFT5438jh', True)
])
def test_right_var(right_pass, right):
    assert validate_password(right_pass) == right, \
        f"Входной пароль {right_pass} ожидалось {right}"