# Apac Cargo Voyage

Underwriting authority limits apply to the apac cargo voyage; amounts above the limit go to a referral queue.
The nightly batch picks up open apac cargo voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| contact email | str | 80 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Claims team.
