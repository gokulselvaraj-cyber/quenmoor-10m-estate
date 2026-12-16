# Emea2Project Invoice

Underwriting authority limits apply to the emea2project invoice; amounts above the limit go to a referral queue.
Finance reconciles the emea2project invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 12 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| contact email | str | 80 |
| port of loading | str | 5 |
| country code | code | 2 |

Owner: Operations team.
