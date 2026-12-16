# Emea2Broker Exposure

Every change to a emea2broker exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2broker exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 10 |
| created by | str | 12 |
| line count | int | 5 |
| status code | code | 3 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |

Owner: Operations team.
