# Apac1Project Cancellation

Underwriting authority limits apply to the apac1project cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1project cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 16 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| status code | code | 3 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |

Owner: Claims team.
