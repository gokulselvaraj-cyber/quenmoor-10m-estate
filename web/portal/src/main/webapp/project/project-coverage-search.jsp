<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-coverage-search: project coverage when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Coverage" />
</jsp:include>
<div class="qnm-page qnm-project-coverage">
  <h1>Project Coverage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Coverage no</th>
      <th>Project ref</th>
      <th>Voyage ref</th>
      <th>Peril code</th>
      <th>Surveyor ref</th>
      <th>Updated ts</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectCoverageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.coverageNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectCoverage.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-coverage.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectCoverage.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-coverage.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectCoverage.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-coverage.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${projectCoverage.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-coverage.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCoverage.countryCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCoverage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectCoverage.coverageNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-coverage.coverage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(projectCoverage.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectCoverage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${projectCoverage.updatedTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCoverage.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectCoverage.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCoverage.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(projectCoverage.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${projectCoverage.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-coverage.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${projectCoverage.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-coverage.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectCoverage.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectCoverage.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-coverage.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(projectCoverage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${projectCoverage.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-coverage.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectCoverage.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(projectCoverage.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${projectCoverage.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-coverage.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${projectCoverage.coverageNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-coverage.coverage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectCoverage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${projectCoverage.coverageNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-coverage.coverage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(projectCoverage.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(projectCoverage.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectCoverage.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectCoverage.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-coverage.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${projectCoverage.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-coverage.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectCoverage.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${projectCoverage.coverageNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCoverage.coverageNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(projectCoverage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${projectCoverage.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-coverage.country-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
