# Emea1Broker Ledger

Finance reconciles the emea1broker ledger totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1broker ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 10 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| contact email | str | 80 |
| sum insured | dec | 15 |

Owner: Operations team.
