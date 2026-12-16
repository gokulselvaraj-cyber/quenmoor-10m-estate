# Emea2Project Inspection

Finance reconciles the emea2project inspection totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2project inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 16 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| contact email | str | 80 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
