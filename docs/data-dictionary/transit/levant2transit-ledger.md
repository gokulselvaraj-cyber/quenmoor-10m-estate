# Levant2Transit Ledger

The nightly batch picks up open levant2transit ledger records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2transit ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 16 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| priority | int | 3 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| treaty ref | str | 12 |

Owner: Finance team.
