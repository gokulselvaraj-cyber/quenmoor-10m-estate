# Amer1Inland Limit

The nightly batch picks up open amer1inland limit records and carries them into the bordereau extract.
The amer1inland limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 10 |
| country code | code | 2 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| created by | str | 12 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.
