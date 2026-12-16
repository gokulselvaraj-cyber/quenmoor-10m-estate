# Iberia1Storage Depot

The iberia1storage depot is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1storage depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 12 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| remarks | str | 120 |

Owner: Underwriting team.
