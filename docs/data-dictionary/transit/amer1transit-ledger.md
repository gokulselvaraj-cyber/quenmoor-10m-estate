# Amer1Transit Ledger

The amer1transit ledger is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1transit ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 16 |
| peril code | code | 4 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| line count | int | 5 |
| effective date | date | 8 |

Owner: Operations team.
