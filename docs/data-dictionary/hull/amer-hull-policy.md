# Amer Hull Policy

The nightly batch picks up open amer hull policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer hull policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 12 |
| priority | int | 3 |
| created by | str | 12 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| container count | int | 5 |
| broker ref | str | 14 |

Owner: Underwriting team.
