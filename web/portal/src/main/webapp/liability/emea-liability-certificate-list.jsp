<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-liability-certificate-list: emea liability certificate after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Liability Certificate" />
</jsp:include>
<div class="qnm-page qnm-emea-liability-certificate">
  <h1>Emea Liability Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Liability ref</th>
      <th>Approved flag</th>
      <th>Status code</th>
      <th>Port of loading</th>
      <th>Currency code</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaLiabilityCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaLiabilityCertificate.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-certificate.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCertificate.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-certificate.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCertificate.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-certificate.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaLiabilityCertificate.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${emeaLiabilityCertificate.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-certificate.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCertificate.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-certificate.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaLiabilityCertificate.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilityCertificate.certificateNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityCertificate.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-certificate.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCertificate.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-certificate.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaLiabilityCertificate.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaLiabilityCertificate.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaLiabilityCertificate.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaLiabilityCertificate.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${emeaLiabilityCertificate.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-certificate.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityCertificate.certificateNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaLiabilityCertificate.contactEmail == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCertificate.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityCertificate.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-certificate.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCertificate.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-certificate.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityCertificate.currencyCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCertificate.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityCertificate.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-certificate.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityCertificate.currencyCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCertificate.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaLiabilityCertificate.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaLiabilityCertificate.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-certificate.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCertificate.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-certificate.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCertificate.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-certificate.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCertificate.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-certificate.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaLiabilityCertificate.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaLiabilityCertificate.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(emeaLiabilityCertificate.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${emeaLiabilityCertificate.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-certificate.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaLiabilityCertificate.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${emeaLiabilityCertificate.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-certificate.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityCertificate.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCertificate.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityCertificate.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-certificate.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCertificate.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-certificate.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityCertificate.contactEmail == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCertificate.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
