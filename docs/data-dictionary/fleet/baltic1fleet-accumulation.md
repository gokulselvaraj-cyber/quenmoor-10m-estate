# Baltic1Fleet Accumulation

The nightly batch picks up open baltic1fleet accumulation records and carries them into the bordereau extract.
Every change to a baltic1fleet accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 10 |
| approved flag | bool | 1 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| container count | int | 5 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
