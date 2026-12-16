# Nordic Broker Peril

Every change to a nordic broker peril is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic broker peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 16 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| currency code | code | 3 |

Owner: Reinsurance team.
