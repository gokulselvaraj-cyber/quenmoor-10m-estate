<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-certificate-summary: cargo certificate when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Certificate" />
</jsp:include>
<div class="qnm-page qnm-cargo-certificate">
  <h1>Cargo Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Cargo ref</th>
      <th>Country code</th>
      <th>Priority</th>
      <th>Cargo class</th>
      <th>Updated ts</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoCertificate.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-certificate.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCertificate.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCertificate.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCertificate.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-certificate.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCertificate.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-certificate.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCertificate.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-certificate.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCertificate.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-certificate.priority.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCertificate.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-certificate.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCertificate.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCertificate.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCertificate.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-certificate.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(cargoCertificate.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${cargoCertificate.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-certificate.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(cargoCertificate.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${cargoCertificate.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-certificate.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(cargoCertificate.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${cargoCertificate.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-certificate.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCertificate.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-certificate.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCertificate.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-certificate.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="certificateNo">Certificate no</label>
    <input type="text" id="certificateNo" name="certificateNo" value="${fn:escapeXml(cargoCertificate.certificateNo)}" />
    <span class="hint"><fmt:message key="hint.certificate-no" /></span>
  </div>
  <c:if test="${cargoCertificate.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-certificate.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCertificate.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-certificate.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCertificate.cargoRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCertificate.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(cargoCertificate.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoCertificate.priority == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCertificate.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoCertificate.cargoClass == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCertificate.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(cargoCertificate.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoCertificate.deductibleAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCertificate.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCertificate.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-certificate.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCertificate.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-certificate.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCertificate.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-certificate.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCertificate.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCertificate.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(cargoCertificate.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoCertificate.countryCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCertificate.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(cargoCertificate.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${cargoCertificate.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-certificate.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCertificate.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-certificate.priority.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
