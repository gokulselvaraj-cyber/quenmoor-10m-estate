      * ==================================================================
      * COPYBOOK : REFM048V - BALTIC MARINE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFM048V.
           05  REFM-REC-TYPE        PIC X(2).
           05  REFM-REFERRAL-NO           PIC X(12).
           05  REFM-MARINE-REF            PIC X(10).
           05  REFM-EXPIRY-DATE           PIC 9(8).
           05  REFM-EXPIRY-DATE-R REDEFINES REFM-EXPIRY-DATE.
               10  REFM-YYYY  PIC 9(4).
               10  REFM-MM    PIC 99.
               10  REFM-DD    PIC 99.
           05  REFM-TREATY-REF            PIC X(12).
           05  REFM-EFFECTIVE-DATE        PIC 9(8).
           05  REFM-EFFECTIVE-DATE-R REDEFINES REFM-EFFECTIVE-DATE.
               10  REFM-YYYY  PIC 9(4).
               10  REFM-MM    PIC 99.
               10  REFM-DD    PIC 99.
           05  REFM-QUANTITY              PIC S9(9) COMP.
           05  REFM-STATUS-CODE           PIC X(3).
           05  REFM-LINE-COUNT            PIC S9(9) COMP.
           05  REFM-CONTACT-EMAIL         PIC X(80).
           05  REFM-VESSEL-NAME           PIC X(40).
           05  REFM-LIEN-FLAG             PIC X.
           05  REFM-SURVEYOR-REF          PIC X(12).
           05  REFM-CURRENCY-CODE         PIC X(3).
           05  REFM-FILLER          PIC X(23).
