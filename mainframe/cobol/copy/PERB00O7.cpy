      * ==================================================================
      * COPYBOOK : PERB00O7 - EMEA BROKER PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERB00O7.
           05  PERB-REC-TYPE        PIC X(2).
           05  PERB-PERIL-NO              PIC X(12).
           05  PERB-BROKER-REF            PIC X(16).
           05  PERB-VESSEL-NAME           PIC X(40).
           05  PERB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERB-LINE-COUNT            PIC S9(9) COMP.
           05  PERB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERB-LIEN-FLAG             PIC X.
           05  PERB-CONTACT-EMAIL         PIC X(80).
           05  PERB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERB-REMARKS               PIC X(120).
           05  PERB-STATUS-CODE           PIC X(3).
           05  PERB-SURVEYOR-REF          PIC X(12).
           05  PERB-EFFECTIVE-DATE        PIC 9(8).
           05  PERB-EFFECTIVE-DATE-R REDEFINES PERB-EFFECTIVE-DATE.
               10  PERB-YYYY  PIC 9(4).
               10  PERB-MM    PIC 99.
               10  PERB-DD    PIC 99.
           05  PERB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERB-FILLER          PIC X(23).
