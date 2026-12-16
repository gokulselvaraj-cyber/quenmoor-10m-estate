# Levant Liability Certificate

The nightly batch picks up open levant liability certificate records and carries them into the bordereau extract.
Finance reconciles the levant liability certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 10 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| status code | code | 3 |
| insured name | str | 60 |

Owner: Underwriting team.
