      * ==================================================================
      * COPYBOOK : VESI04JP - LEVANT INLAND VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESI04JP.
           05  VESI-REC-TYPE        PIC X(2).
           05  VESI-VESSEL-NO             PIC X(12).
           05  VESI-INLAND-REF            PIC X(10).
           05  VESI-VOYAGE-REF            PIC X(16).
           05  VESI-CREATED-BY            PIC X(12).
           05  VESI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESI-LIEN-FLAG             PIC X.
           05  VESI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESI-SURVEYOR-REF          PIC X(12).
           05  VESI-EXPIRY-DATE           PIC 9(8).
           05  VESI-EXPIRY-DATE-R REDEFINES VESI-EXPIRY-DATE.
               10  VESI-YYYY  PIC 9(4).
               10  VESI-MM    PIC 99.
               10  VESI-DD    PIC 99.
           05  VESI-PORT-OF-DISCHARGE     PIC X(5).
           05  VESI-FILLER          PIC X(29).
