<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-recovery-list: project recovery for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Recovery" />
</jsp:include>
<div class="qnm-page qnm-project-recovery">
  <h1>Project Recovery</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Recovery no</th>
      <th>Project ref</th>
      <th>Surveyor ref</th>
      <th>Priority</th>
      <th>Approved flag</th>
      <th>Gross amount</th>
      <th>Port of discharge</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectRecoveryList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.recoveryNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectRecovery.vesselName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRecovery.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectRecovery.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(projectRecovery.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${projectRecovery.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-recovery.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectRecovery.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectRecovery.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-recovery.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectRecovery.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${projectRecovery.lienFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRecovery.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRecovery.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-recovery.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRecovery.containerCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRecovery.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRecovery.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-recovery.priority.notice" />
    </div>
  </c:if>
  <c:if test="${projectRecovery.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-recovery.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectRecovery.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-recovery.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRecovery.projectRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRecovery.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectRecovery.priority == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRecovery.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRecovery.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-recovery.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectRecovery.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-recovery.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRecovery.lienFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRecovery.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectRecovery.lienFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRecovery.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(projectRecovery.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${projectRecovery.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRecovery.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRecovery.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-recovery.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectRecovery.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-recovery.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectRecovery.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-recovery.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(projectRecovery.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${projectRecovery.grossAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRecovery.grossAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
