      * ==================================================================
      * COPYBOOK : CESB07WV - GULF1BROKER CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESB07WV.
           05  CESB-REC-TYPE        PIC X(2).
           05  CESB-CESSION-NO            PIC X(12).
           05  CESB-BROKER-REF            PIC X(10).
           05  CESB-LIEN-FLAG             PIC X.
           05  CESB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESB-INSURED-NAME          PIC X(60).
           05  CESB-CREATED-TS            PIC X(26).
           05  CESB-VOYAGE-REF            PIC X(16).
           05  CESB-TREATY-REF            PIC X(12).
           05  CESB-CONTACT-EMAIL         PIC X(80).
           05  CESB-EFFECTIVE-DATE        PIC 9(8).
           05  CESB-EFFECTIVE-DATE-R REDEFINES CESB-EFFECTIVE-DATE.
               10  CESB-YYYY  PIC 9(4).
               10  CESB-MM    PIC 99.
               10  CESB-DD    PIC 99.
           05  CESB-SETTLEMENT-DATE       PIC 9(8).
           05  CESB-SETTLEMENT-DATE-R REDEFINES CESB-SETTLEMENT-DATE.
               10  CESB-YYYY  PIC 9(4).
               10  CESB-MM    PIC 99.
               10  CESB-DD    PIC 99.
           05  CESB-SURVEYOR-REF          PIC X(12).
           05  CESB-PORT-OF-DISCHARGE     PIC X(5).
           05  CESB-FILLER          PIC X(23).
