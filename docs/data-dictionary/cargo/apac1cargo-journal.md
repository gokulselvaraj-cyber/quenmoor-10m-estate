# Apac1Cargo Journal

Finance reconciles the apac1cargo journal totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1cargo journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 16 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| created by | str | 12 |
| line count | int | 5 |
| vessel name | str | 40 |
| country code | code | 2 |
| port of discharge | str | 5 |
| quantity | int | 9 |

Owner: Reinsurance team.
