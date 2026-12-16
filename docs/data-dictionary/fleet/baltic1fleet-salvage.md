# Baltic1Fleet Salvage

Underwriting authority limits apply to the baltic1fleet salvage; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1fleet salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 16 |
| approved flag | bool | 1 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| created by | str | 12 |

Owner: Operations team.
