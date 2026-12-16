# Emea1Broker Reserve

Underwriting authority limits apply to the emea1broker reserve; amounts above the limit go to a referral queue.
Finance reconciles the emea1broker reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 16 |
| quantity | int | 9 |
| created ts | ts | 26 |
| peril code | code | 4 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Claims team.
