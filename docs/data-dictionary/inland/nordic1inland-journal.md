# Nordic1Inland Journal

Every change to a nordic1inland journal is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1inland journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 16 |
| line count | int | 5 |
| country code | code | 2 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| priority | int | 3 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
