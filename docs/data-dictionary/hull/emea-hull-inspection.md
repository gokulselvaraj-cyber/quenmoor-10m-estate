# Emea Hull Inspection

The nightly batch picks up open emea hull inspection records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea hull inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| vessel name | str | 40 |

Owner: Operations team.
