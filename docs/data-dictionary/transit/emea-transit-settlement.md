# Emea Transit Settlement

Underwriting authority limits apply to the emea transit settlement; amounts above the limit go to a referral queue.
Finance reconciles the emea transit settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 10 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| container count | int | 5 |
| created ts | ts | 26 |
| priority | int | 3 |
| contact email | str | 80 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| country code | code | 2 |

Owner: Finance team.
