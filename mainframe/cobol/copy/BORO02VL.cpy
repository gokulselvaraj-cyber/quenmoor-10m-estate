      * ==================================================================
      * COPYBOOK : BORO02VL - IBERIA OFFSHORE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORO02VL.
           05  BORO-REC-TYPE        PIC X(2).
           05  BORO-BORDEREAU-NO          PIC X(12).
           05  BORO-OFFSHORE-REF          PIC X(12).
           05  BORO-TREATY-REF            PIC X(12).
           05  BORO-EXPIRY-DATE           PIC 9(8).
           05  BORO-EXPIRY-DATE-R REDEFINES BORO-EXPIRY-DATE.
               10  BORO-YYYY  PIC 9(4).
               10  BORO-MM    PIC 99.
               10  BORO-DD    PIC 99.
           05  BORO-INSURED-NAME          PIC X(60).
           05  BORO-EFFECTIVE-DATE        PIC 9(8).
           05  BORO-EFFECTIVE-DATE-R REDEFINES BORO-EFFECTIVE-DATE.
               10  BORO-YYYY  PIC 9(4).
               10  BORO-MM    PIC 99.
               10  BORO-DD    PIC 99.
           05  BORO-PORT-OF-DISCHARGE     PIC X(5).
           05  BORO-LIEN-FLAG             PIC X.
           05  BORO-PRIORITY              PIC S9(9) COMP.
           05  BORO-BROKER-REF            PIC X(14).
           05  BORO-UPDATED-TS            PIC X(26).
           05  BORO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORO-VOYAGE-REF            PIC X(16).
           05  BORO-FILLER          PIC X(25).
