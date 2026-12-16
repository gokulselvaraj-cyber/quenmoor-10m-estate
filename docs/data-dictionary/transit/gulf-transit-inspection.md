# Gulf Transit Inspection

Underwriting authority limits apply to the gulf transit inspection; amounts above the limit go to a referral queue.
Finance reconciles the gulf transit inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| transit ref | str | 12 |
| effective date | date | 8 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Claims team.
