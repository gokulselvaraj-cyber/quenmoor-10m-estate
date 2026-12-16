# Baltic Transit Document

Every change to a baltic transit document is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic transit document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 12 |
| remarks | str | 120 |
| status code | code | 3 |
| line count | int | 5 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| country code | code | 2 |
| port of discharge | str | 5 |
| quantity | int | 9 |

Owner: Reinsurance team.
