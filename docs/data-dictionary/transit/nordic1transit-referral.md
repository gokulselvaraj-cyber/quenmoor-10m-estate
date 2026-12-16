# Nordic1Transit Referral

Every change to a nordic1transit referral is written to the audit table with the user id and a timestamp.
Every change to a nordic1transit referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 10 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| peril code | code | 4 |

Owner: Underwriting team.
