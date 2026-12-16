      * ==================================================================
      * COPYBOOK : PRES01MT - APAC STORAGE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRES01MT.
           05  PRES-REC-TYPE        PIC X(2).
           05  PRES-PREMIUM-NO            PIC X(12).
           05  PRES-STORAGE-REF           PIC X(16).
           05  PRES-REMARKS               PIC X(120).
           05  PRES-LIEN-FLAG             PIC X.
           05  PRES-LINE-COUNT            PIC S9(9) COMP.
           05  PRES-PORT-OF-LOADING       PIC X(5).
           05  PRES-CONTACT-EMAIL         PIC X(80).
           05  PRES-COUNTRY-CODE          PIC X(2).
           05  PRES-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PRES-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PRES-CURRENCY-CODE         PIC X(3).
           05  PRES-SURVEYOR-REF          PIC X(12).
           05  PRES-QUANTITY              PIC S9(9) COMP.
           05  PRES-FILLER          PIC X(21).
