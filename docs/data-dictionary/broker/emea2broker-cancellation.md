# Emea2Broker Cancellation

The emea2broker cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2broker cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 12 |
| expiry date | date | 8 |
| created by | str | 12 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| port of discharge | str | 5 |

Owner: Claims team.
