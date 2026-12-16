# Amer1Project Commission

Every change to a amer1project commission is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1project commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| project ref | str | 10 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| quantity | int | 9 |
| effective date | date | 8 |

Owner: Underwriting team.
