      * ==================================================================
      * COPYBOOK : CARF00O8 - EMEA FLEET CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARF00O8.
           05  CARF-REC-TYPE        PIC X(2).
           05  CARF-CARRIER-NO            PIC X(12).
           05  CARF-FLEET-REF             PIC X(16).
           05  CARF-PORT-OF-LOADING       PIC X(5).
           05  CARF-SURVEYOR-REF          PIC X(12).
           05  CARF-APPROVED-FLAG         PIC X.
           05  CARF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARF-EXPIRY-DATE           PIC 9(8).
           05  CARF-EXPIRY-DATE-R REDEFINES CARF-EXPIRY-DATE.
               10  CARF-YYYY  PIC 9(4).
               10  CARF-MM    PIC 99.
               10  CARF-DD    PIC 99.
           05  CARF-COUNTRY-CODE          PIC X(2).
           05  CARF-CARGO-CLASS           PIC X(4).
           05  CARF-CONTACT-EMAIL         PIC X(80).
           05  CARF-PERIL-CODE            PIC X(4).
           05  CARF-FILLER          PIC X(24).
