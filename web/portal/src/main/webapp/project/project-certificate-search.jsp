<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-certificate-search: project certificate for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Certificate" />
</jsp:include>
<div class="qnm-page qnm-project-certificate">
  <h1>Project Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Project ref</th>
      <th>Updated ts</th>
      <th>Port of loading</th>
      <th>Priority</th>
      <th>Approved flag</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectCertificate.settlementDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCertificate.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectCertificate.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${projectCertificate.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-certificate.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectCertificate.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-certificate.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectCertificate.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-certificate.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectCertificate.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(projectCertificate.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(projectCertificate.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${projectCertificate.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-certificate.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectCertificate.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-certificate.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${projectCertificate.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-certificate.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCertificate.portOfLoading == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCertificate.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectCertificate.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${projectCertificate.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-certificate.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${projectCertificate.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-certificate.priority.notice" />
    </div>
  </c:if>
  <c:if test="${projectCertificate.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-certificate.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCertificate.certificateNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectCertificate.containerCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCertificate.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectCertificate.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-certificate.priority.notice" />
    </div>
  </c:if>
  <c:if test="${projectCertificate.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-certificate.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCertificate.cargoClass == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCertificate.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectCertificate.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-certificate.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectCertificate.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-certificate.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${projectCertificate.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-certificate.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(projectCertificate.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectCertificate.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${projectCertificate.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-certificate.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(projectCertificate.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${projectCertificate.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-certificate.priority.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
