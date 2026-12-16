# Nordic1Transit Recovery

Underwriting authority limits apply to the nordic1transit recovery; amounts above the limit go to a referral queue.
The nordic1transit recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 16 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| contact email | str | 80 |
| insured name | str | 60 |
| sum insured | dec | 15 |

Owner: Claims team.
