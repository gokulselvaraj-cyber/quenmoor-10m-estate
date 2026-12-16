# Amer Reinsurance Claim

The nightly batch picks up open amer reinsurance claim records and carries them into the bordereau extract.
Every change to a amer reinsurance claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| reinsurance ref | str | 16 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| country code | code | 2 |
| effective date | date | 8 |

Owner: Operations team.
