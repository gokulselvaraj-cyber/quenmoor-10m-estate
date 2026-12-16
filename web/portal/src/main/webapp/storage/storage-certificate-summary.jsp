<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-certificate-summary: storage certificate after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Certificate" />
</jsp:include>
<div class="qnm-page qnm-storage-certificate">
  <h1>Storage Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Storage ref</th>
      <th>Contact email</th>
      <th>Sum insured</th>
      <th>Cancelled flag</th>
      <th>Port of discharge</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(storageCertificate.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${storageCertificate.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-certificate.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(storageCertificate.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(storageCertificate.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(storageCertificate.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${storageCertificate.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-certificate.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageCertificate.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-certificate.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageCertificate.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-certificate.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCertificate.perilCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCertificate.deductibleAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCertificate.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-certificate.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageCertificate.certificateNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCertificate.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCertificate.contactEmail == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCertificate.certificateNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCertificate.portOfDischarge == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCertificate.cancelledFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCertificate.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-certificate.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageCertificate.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-certificate.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageCertificate.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-certificate.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCertificate.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-certificate.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCertificate.storageRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCertificate.currencyCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCertificate.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCertificate.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-certificate.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageCertificate.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-certificate.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageCertificate.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-certificate.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCertificate.cancelledFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(storageCertificate.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCertificate.voyageRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCertificate.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-certificate.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(storageCertificate.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${storageCertificate.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-certificate.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(storageCertificate.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${storageCertificate.certificateNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-certificate.certificate-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
