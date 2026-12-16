# Levant2Transit Lineslip

Every change to a levant2transit lineslip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2transit lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 16 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| status code | code | 3 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |

Owner: Underwriting team.
