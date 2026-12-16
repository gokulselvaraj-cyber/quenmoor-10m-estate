# Emea Inland Coverage

Finance reconciles the emea inland coverage totals against the ledger at the end of each period.
The nightly batch picks up open emea inland coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| inland ref | str | 10 |
| country code | code | 2 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| quantity | int | 9 |

Owner: Underwriting team.
