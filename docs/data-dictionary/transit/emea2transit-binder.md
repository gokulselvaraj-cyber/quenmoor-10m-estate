# Emea2Transit Binder

Every change to a emea2transit binder is written to the audit table with the user id and a timestamp.
Every change to a emea2transit binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 10 |
| net amount | dec | 15 |
| status code | code | 3 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| priority | int | 3 |
| quantity | int | 9 |
| effective date | date | 8 |
| reserve amount | dec | 15 |

Owner: Claims team.
