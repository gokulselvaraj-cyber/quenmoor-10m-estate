# Gulf Offshore Condition

The nightly batch picks up open gulf offshore condition records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf offshore condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 12 |
| container count | int | 5 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
