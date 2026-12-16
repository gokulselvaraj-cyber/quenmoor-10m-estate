# Apac1Reinsurance Renewal

Every change to a apac1reinsurance renewal is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1reinsurance renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| reinsurance ref | str | 16 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| surveyor ref | str | 12 |

Owner: Claims team.
