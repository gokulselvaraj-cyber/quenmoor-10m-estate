# Cargo Certificate

The nightly batch picks up open cargo certificate records and carries them into the bordereau extract.
The cargo certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 10 |
| country code | code | 2 |
| priority | int | 3 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| line count | int | 5 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| contact email | str | 80 |
| created by | str | 12 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
