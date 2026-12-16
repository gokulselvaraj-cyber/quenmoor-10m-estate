# Emea1Transit Carrier

Every change to a emea1transit carrier is written to the audit table with the user id and a timestamp.
Every change to a emea1transit carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 12 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| line count | int | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
