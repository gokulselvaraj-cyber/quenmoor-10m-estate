# Apac Liability Quote

The nightly batch picks up open apac liability quote records and carries them into the bordereau extract.
Every change to a apac liability quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |

Owner: Finance team.
