# Emea Broker Instalment

The nightly batch picks up open emea broker instalment records and carries them into the bordereau extract.
Every change to a emea broker instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 10 |
| contact email | str | 80 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| remarks | str | 120 |
| container count | int | 5 |
| created ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Claims team.
