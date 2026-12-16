      * ==================================================================
      * COPYBOOK : VESH00KD - EMEA HULL VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESH00KD.
           05  VESH-REC-TYPE        PIC X(2).
           05  VESH-VESSEL-NO             PIC X(12).
           05  VESH-HULL-REF              PIC X(10).
           05  VESH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESH-BROKER-REF            PIC X(14).
           05  VESH-EFFECTIVE-DATE        PIC 9(8).
           05  VESH-EFFECTIVE-DATE-R REDEFINES VESH-EFFECTIVE-DATE.
               10  VESH-YYYY  PIC 9(4).
               10  VESH-MM    PIC 99.
               10  VESH-DD    PIC 99.
           05  VESH-COUNTRY-CODE          PIC X(2).
           05  VESH-PERIL-CODE            PIC X(4).
           05  VESH-UPDATED-TS            PIC X(26).
           05  VESH-SURVEYOR-REF          PIC X(12).
           05  VESH-LIEN-FLAG             PIC X.
           05  VESH-APPROVED-FLAG         PIC X.
           05  VESH-PORT-OF-DISCHARGE     PIC X(5).
           05  VESH-FILLER          PIC X(29).
