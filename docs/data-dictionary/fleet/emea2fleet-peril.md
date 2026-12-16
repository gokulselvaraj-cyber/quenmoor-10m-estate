# Emea2Fleet Peril

The nightly batch picks up open emea2fleet peril records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2fleet peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 16 |
| treaty ref | str | 12 |
| country code | code | 2 |
| lien flag | bool | 1 |
| container count | int | 5 |
| priority | int | 3 |
| peril code | code | 4 |
| line count | int | 5 |
| effective date | date | 8 |

Owner: Underwriting team.
