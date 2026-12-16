# Emea1Transit Journal

The nightly batch picks up open emea1transit journal records and carries them into the bordereau extract.
The emea1transit journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 16 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| container count | int | 5 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| remarks | str | 120 |

Owner: Claims team.
