# Emea2Offshore Ledger

Every change to a emea2offshore ledger is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2offshore ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 12 |
| insured name | str | 60 |
| expiry date | date | 8 |
| container count | int | 5 |
| treaty ref | str | 12 |
| created by | str | 12 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| contact email | str | 80 |
| tax amount | dec | 13 |

Owner: Finance team.
