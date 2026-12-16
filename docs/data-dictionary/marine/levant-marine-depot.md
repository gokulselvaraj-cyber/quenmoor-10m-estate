# Levant Marine Depot

Every change to a levant marine depot is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant marine depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 10 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| expiry date | date | 8 |

Owner: Underwriting team.
