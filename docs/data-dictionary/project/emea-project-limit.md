# Emea Project Limit

The nightly batch picks up open emea project limit records and carries them into the bordereau extract.
The emea project limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 12 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| created by | str | 12 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Reinsurance team.
