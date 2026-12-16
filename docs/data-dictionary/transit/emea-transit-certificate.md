# Emea Transit Certificate

The nightly batch picks up open emea transit certificate records and carries them into the bordereau extract.
The nightly batch picks up open emea transit certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 12 |
| status code | code | 3 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| settlement date | date | 8 |
| currency code | code | 3 |
| container count | int | 5 |
| created by | str | 12 |

Owner: Claims team.
