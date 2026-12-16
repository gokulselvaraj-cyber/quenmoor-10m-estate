# Gulf Inland Reconciliation

The nightly batch picks up open gulf inland reconciliation records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf inland reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 10 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| peril code | code | 4 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| expiry date | date | 8 |
| port of loading | str | 5 |

Owner: Claims team.
