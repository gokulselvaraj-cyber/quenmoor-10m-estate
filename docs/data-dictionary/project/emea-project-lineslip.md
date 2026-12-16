# Emea Project Lineslip

The nightly batch picks up open emea project lineslip records and carries them into the bordereau extract.
Finance reconciles the emea project lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 16 |
| broker ref | str | 14 |
| container count | int | 5 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| created by | str | 12 |
| country code | code | 2 |
| currency code | code | 3 |

Owner: Underwriting team.
