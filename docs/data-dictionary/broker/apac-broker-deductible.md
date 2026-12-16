# Apac Broker Deductible

Every change to a apac broker deductible is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac broker deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 10 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| line count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
