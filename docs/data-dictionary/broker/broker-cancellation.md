# Broker Cancellation

Every change to a broker cancellation is written to the audit table with the user id and a timestamp.
Every change to a broker cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 16 |
| currency code | code | 3 |
| created by | str | 12 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| container count | int | 5 |

Owner: Underwriting team.
