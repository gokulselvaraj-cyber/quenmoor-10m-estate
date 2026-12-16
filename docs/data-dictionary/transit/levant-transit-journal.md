# Levant Transit Journal

The nightly batch picks up open levant transit journal records and carries them into the bordereau extract.
The nightly batch picks up open levant transit journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 16 |
| peril code | code | 4 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| line count | int | 5 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Underwriting team.
