# Levant Marine Endorsement

The nightly batch picks up open levant marine endorsement records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant marine endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 16 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| created by | str | 12 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| line count | int | 5 |
| broker ref | str | 14 |
| quantity | int | 9 |

Owner: Operations team.
