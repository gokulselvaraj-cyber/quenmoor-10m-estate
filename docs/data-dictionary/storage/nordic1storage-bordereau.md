# Nordic1Storage Bordereau

Underwriting authority limits apply to the nordic1storage bordereau; amounts above the limit go to a referral queue.
Finance reconciles the nordic1storage bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 10 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| port of loading | str | 5 |

Owner: Reinsurance team.
