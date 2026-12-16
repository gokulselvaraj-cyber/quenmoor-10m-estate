# Emea1Broker Rate

Every change to a emea1broker rate is written to the audit table with the user id and a timestamp.
The emea1broker rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 10 |
| effective date | date | 8 |
| country code | code | 2 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| port of loading | str | 5 |
| status code | code | 3 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |

Owner: Claims team.
