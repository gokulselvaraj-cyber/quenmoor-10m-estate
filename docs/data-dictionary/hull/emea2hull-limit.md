# Emea2Hull Limit

Every change to a emea2hull limit is written to the audit table with the user id and a timestamp.
Every change to a emea2hull limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 16 |
| country code | code | 2 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| cargo class | code | 4 |

Owner: Underwriting team.
