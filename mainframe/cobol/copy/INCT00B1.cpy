      * ==================================================================
      * COPYBOOK : INCT00B1 - TRANSIT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCT00B1.
           05  INCT-REC-TYPE        PIC X(2).
           05  INCT-INCIDENT-NO           PIC X(12).
           05  INCT-TRANSIT-REF           PIC X(12).
           05  INCT-VESSEL-NAME           PIC X(40).
           05  INCT-STATUS-CODE           PIC X(3).
           05  INCT-CONTACT-EMAIL         PIC X(80).
           05  INCT-BROKER-REF            PIC X(14).
           05  INCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCT-PORT-OF-LOADING       PIC X(5).
           05  INCT-LIEN-FLAG             PIC X.
           05  INCT-EFFECTIVE-DATE        PIC 9(8).
           05  INCT-EFFECTIVE-DATE-R REDEFINES INCT-EFFECTIVE-DATE.
               10  INCT-YYYY  PIC 9(4).
               10  INCT-MM    PIC 99.
               10  INCT-DD    PIC 99.
           05  INCT-PRIORITY              PIC S9(9) COMP.
           05  INCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCT-FILLER          PIC X(29).
