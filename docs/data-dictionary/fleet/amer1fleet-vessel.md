# Amer1Fleet Vessel

Underwriting authority limits apply to the amer1fleet vessel; amounts above the limit go to a referral queue.
Finance reconciles the amer1fleet vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 10 |
| quantity | int | 9 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| country code | code | 2 |
| lien flag | bool | 1 |

Owner: Finance team.
