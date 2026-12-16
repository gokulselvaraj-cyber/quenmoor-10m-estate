# Nordic Reinsurance Payment

Every change to a nordic reinsurance payment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic reinsurance payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 12 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| status code | code | 3 |
| country code | code | 2 |
| line count | int | 5 |
| created ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
