<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-offshore-certificate-list: emea offshore certificate before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Offshore Certificate" />
</jsp:include>
<div class="qnm-page qnm-emea-offshore-certificate">
  <h1>Emea Offshore Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Offshore ref</th>
      <th>Created ts</th>
      <th>Status code</th>
      <th>Lien flag</th>
      <th>Line count</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaOffshoreCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaOffshoreCertificate.certificateNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaOffshoreCertificate.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaOffshoreCertificate.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-certificate.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreCertificate.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCertificate.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaOffshoreCertificate.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaOffshoreCertificate.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-certificate.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaOffshoreCertificate.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="certificateNo">Certificate no</label>
    <input type="text" id="certificateNo" name="certificateNo" value="${fn:escapeXml(emeaOffshoreCertificate.certificateNo)}" />
    <span class="hint"><fmt:message key="hint.certificate-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaOffshoreCertificate.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreCertificate.createdTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCertificate.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreCertificate.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCertificate.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaOffshoreCertificate.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreCertificate.vesselName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCertificate.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreCertificate.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-certificate.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCertificate.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-certificate.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCertificate.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-certificate.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreCertificate.statusCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCertificate.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreCertificate.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-certificate.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreCertificate.statusCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCertificate.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreCertificate.lineCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCertificate.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreCertificate.certificateNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCertificate.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-certificate.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCertificate.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-certificate.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCertificate.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-certificate.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCertificate.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-certificate.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreCertificate.certificateNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreCertificate.createdTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCertificate.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreCertificate.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-certificate.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreCertificate.certificateNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreCertificate.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-certificate.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreCertificate.certificateNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreCertificate.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-certificate.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreCertificate.createdTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreCertificate.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreCertificate.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-certificate.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCertificate.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-certificate.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreCertificate.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-certificate.approved-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
