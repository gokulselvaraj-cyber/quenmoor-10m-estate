# Amer Reinsurance Depot

The nightly batch picks up open amer reinsurance depot records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer reinsurance depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 10 |
| broker ref | str | 14 |
| line count | int | 5 |
| approved flag | bool | 1 |
| status code | code | 3 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| vessel name | str | 40 |

Owner: Claims team.
