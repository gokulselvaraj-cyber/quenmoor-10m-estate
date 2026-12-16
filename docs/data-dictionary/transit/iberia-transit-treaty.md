# Iberia Transit Treaty

Finance reconciles the iberia transit treaty totals against the ledger at the end of each period.
The iberia transit treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| transit ref | str | 16 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| country code | code | 2 |
| created by | str | 12 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Operations team.
