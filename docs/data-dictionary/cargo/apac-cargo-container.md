# Apac Cargo Container

The nightly batch picks up open apac cargo container records and carries them into the bordereau extract.
Every change to a apac cargo container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 10 |
| country code | code | 2 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| cargo class | code | 4 |
| lien flag | bool | 1 |

Owner: Underwriting team.
