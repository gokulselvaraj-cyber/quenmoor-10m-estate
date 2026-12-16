      * ==================================================================
      * COPYBOOK : CLAT04Q1 - LEVANT TRANSIT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT04Q1.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAIM-NO              PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(10).
           05  CLAT-PORT-OF-LOADING       PIC X(5).
           05  CLAT-STATUS-CODE           PIC X(3).
           05  CLAT-INSURED-NAME          PIC X(60).
           05  CLAT-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAT-SURVEYOR-REF          PIC X(12).
           05  CLAT-EFFECTIVE-DATE        PIC 9(8).
           05  CLAT-EFFECTIVE-DATE-R REDEFINES CLAT-EFFECTIVE-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-QUANTITY              PIC S9(9) COMP.
           05  CLAT-CONTACT-EMAIL         PIC X(80).
           05  CLAT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAT-BROKER-REF            PIC X(14).
           05  CLAT-LIEN-FLAG             PIC X.
           05  CLAT-FILLER          PIC X(17).
