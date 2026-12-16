# Apac Storage Statement

The apac storage statement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac storage statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 16 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| container count | int | 5 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Claims team.
