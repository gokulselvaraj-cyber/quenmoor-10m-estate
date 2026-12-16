# Gulf Hull Route

The nightly batch picks up open gulf hull route records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf hull route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 16 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Operations team.
