# Apac1Transit Bordereau

The apac1transit bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1transit bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 12 |
| quantity | int | 9 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| priority | int | 3 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| surveyor ref | str | 12 |

Owner: Claims team.
