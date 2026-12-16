# Nordic Reinsurance Statement

The nightly batch picks up open nordic reinsurance statement records and carries them into the bordereau extract.
Every change to a nordic reinsurance statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 12 |
| peril code | code | 4 |
| created by | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
