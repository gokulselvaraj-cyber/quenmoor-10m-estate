# Emea1Inland Statement

The nightly batch picks up open emea1inland statement records and carries them into the bordereau extract.
Finance reconciles the emea1inland statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 16 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| status code | code | 3 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| created by | str | 12 |

Owner: Underwriting team.
