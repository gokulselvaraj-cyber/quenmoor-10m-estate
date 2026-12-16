# Apac Inland Limit

The apac inland limit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac inland limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 10 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| effective date | date | 8 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Claims team.
