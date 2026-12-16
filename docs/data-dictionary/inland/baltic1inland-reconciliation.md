# Baltic1Inland Reconciliation

The nightly batch picks up open baltic1inland reconciliation records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1inland reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 16 |
| cargo class | code | 4 |
| quantity | int | 9 |
| port of loading | str | 5 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
