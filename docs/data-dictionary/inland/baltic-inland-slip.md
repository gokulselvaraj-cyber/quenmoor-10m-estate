# Baltic Inland Slip

Finance reconciles the baltic inland slip totals against the ledger at the end of each period.
The nightly batch picks up open baltic inland slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 16 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| priority | int | 3 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |

Owner: Underwriting team.
