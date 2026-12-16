# Amer1Hull Depot

Underwriting authority limits apply to the amer1hull depot; amounts above the limit go to a referral queue.
Every change to a amer1hull depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| status code | code | 3 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| country code | code | 2 |

Owner: Underwriting team.
