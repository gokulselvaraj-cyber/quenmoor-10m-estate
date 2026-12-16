# Baltic Inland Bordereau

The nightly batch picks up open baltic inland bordereau records and carries them into the bordereau extract.
Finance reconciles the baltic inland bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| inland ref | str | 16 |
| country code | code | 2 |
| lien flag | bool | 1 |
| priority | int | 3 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| quantity | int | 9 |

Owner: Underwriting team.
