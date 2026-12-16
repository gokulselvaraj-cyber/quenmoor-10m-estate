# Emea Storage Allocation

The nightly batch picks up open emea storage allocation records and carries them into the bordereau extract.
The nightly batch picks up open emea storage allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| storage ref | str | 10 |
| treaty ref | str | 12 |
| priority | int | 3 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| effective date | date | 8 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| line count | int | 5 |

Owner: Operations team.
