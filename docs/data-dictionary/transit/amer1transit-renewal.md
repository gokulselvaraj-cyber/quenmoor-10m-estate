# Amer1Transit Renewal

The amer1transit renewal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1transit renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| transit ref | str | 12 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Operations team.
