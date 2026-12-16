      * ==================================================================
      * COPYBOOK : TRES00XK - EMEA STORAGE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRES00XK.
           05  TRES-REC-TYPE        PIC X(2).
           05  TRES-TREATY-NO             PIC X(12).
           05  TRES-STORAGE-REF           PIC X(16).
           05  TRES-EFFECTIVE-DATE        PIC 9(8).
           05  TRES-EFFECTIVE-DATE-R REDEFINES TRES-EFFECTIVE-DATE.
               10  TRES-YYYY  PIC 9(4).
               10  TRES-MM    PIC 99.
               10  TRES-DD    PIC 99.
           05  TRES-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRES-BROKER-REF            PIC X(14).
           05  TRES-LIEN-FLAG             PIC X.
           05  TRES-CONTACT-EMAIL         PIC X(80).
           05  TRES-QUANTITY              PIC S9(9) COMP.
           05  TRES-CREATED-BY            PIC X(12).
           05  TRES-INSURED-NAME          PIC X(60).
           05  TRES-VOYAGE-REF            PIC X(16).
           05  TRES-VESSEL-NAME           PIC X(40).
           05  TRES-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRES-FILLER          PIC X(24).
