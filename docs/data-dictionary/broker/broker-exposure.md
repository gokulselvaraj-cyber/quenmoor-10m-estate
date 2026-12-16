# Broker Exposure

Underwriting authority limits apply to the broker exposure; amounts above the limit go to a referral queue.
Every change to a broker exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 16 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| peril code | code | 4 |

Owner: Claims team.
