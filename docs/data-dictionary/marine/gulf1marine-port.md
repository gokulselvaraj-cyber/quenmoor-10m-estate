# Gulf1Marine Port

The nightly batch picks up open gulf1marine port records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1marine port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 10 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| remarks | str | 120 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |

Owner: Claims team.
