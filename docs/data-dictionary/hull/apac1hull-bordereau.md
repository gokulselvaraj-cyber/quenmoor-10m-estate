# Apac1Hull Bordereau

The nightly batch picks up open apac1hull bordereau records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1hull bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 16 |
| contact email | str | 80 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |
| container count | int | 5 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| effective date | date | 8 |

Owner: Operations team.
