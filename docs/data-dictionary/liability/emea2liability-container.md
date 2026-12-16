# Emea2Liability Container

The nightly batch picks up open emea2liability container records and carries them into the bordereau extract.
Finance reconciles the emea2liability container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 12 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| approved flag | bool | 1 |

Owner: Underwriting team.
