# Baltic Broker Audit

Every change to a baltic broker audit is written to the audit table with the user id and a timestamp.
Every change to a baltic broker audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 16 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| line count | int | 5 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Finance team.
