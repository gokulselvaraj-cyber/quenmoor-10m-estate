# Emea1Broker Exposure

Every change to a emea1broker exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1broker exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 12 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| country code | code | 2 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| created ts | ts | 26 |
| remarks | str | 120 |

Owner: Reinsurance team.
