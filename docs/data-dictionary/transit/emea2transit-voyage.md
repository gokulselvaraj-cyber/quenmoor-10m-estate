# Emea2Transit Voyage

The nightly batch picks up open emea2transit voyage records and carries them into the bordereau extract.
The emea2transit voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 16 |
| quantity | int | 9 |
| priority | int | 3 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| insured name | str | 60 |
| cargo class | code | 4 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |

Owner: Underwriting team.
