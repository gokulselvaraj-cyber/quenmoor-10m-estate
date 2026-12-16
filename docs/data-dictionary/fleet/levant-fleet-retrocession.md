# Levant Fleet Retrocession

The nightly batch picks up open levant fleet retrocession records and carries them into the bordereau extract.
Every change to a levant fleet retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| fleet ref | str | 16 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| cargo class | code | 4 |
| insured name | str | 60 |
| settlement date | date | 8 |
| line count | int | 5 |
| currency code | code | 3 |

Owner: Underwriting team.
