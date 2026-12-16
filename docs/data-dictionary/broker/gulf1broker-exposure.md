# Gulf1Broker Exposure

Every change to a gulf1broker exposure is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1broker exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 10 |
| rate pct | dec | 7 |
| container count | int | 5 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Claims team.
