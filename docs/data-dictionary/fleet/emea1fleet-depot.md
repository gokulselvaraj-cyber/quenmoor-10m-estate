# Emea1Fleet Depot

The nightly batch picks up open emea1fleet depot records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1fleet depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 10 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| line count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
