# Gulf Offshore Adjuster

Underwriting authority limits apply to the gulf offshore adjuster; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf offshore adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 16 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| line count | int | 5 |
| contact email | str | 80 |
| priority | int | 3 |

Owner: Operations team.
