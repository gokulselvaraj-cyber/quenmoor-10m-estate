<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-recovery-list: emea project recovery so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Recovery" />
</jsp:include>
<div class="qnm-page qnm-emea-project-recovery">
  <h1>Emea Project Recovery</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Recovery no</th>
      <th>Project ref</th>
      <th>Gross amount</th>
      <th>Created by</th>
      <th>Rate pct</th>
      <th>Contact email</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectRecoveryList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.recoveryNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaProjectRecovery.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-recovery.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRecovery.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-recovery.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRecovery.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-recovery.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectRecovery.ratePct == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRecovery.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectRecovery.recoveryNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRecovery.recoveryNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRecovery.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-recovery.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRecovery.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-recovery.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectRecovery.approvedFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRecovery.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaProjectRecovery.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaProjectRecovery.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-recovery.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRecovery.recoveryNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRecovery.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-recovery.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(emeaProjectRecovery.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectRecovery.createdBy == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRecovery.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectRecovery.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-recovery.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRecovery.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-recovery.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaProjectRecovery.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaProjectRecovery.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-recovery.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectRecovery.grossAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRecovery.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectRecovery.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-recovery.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="recoveryNo">Recovery no</label>
    <input type="text" id="recoveryNo" name="recoveryNo" value="${fn:escapeXml(emeaProjectRecovery.recoveryNo)}" />
    <span class="hint"><fmt:message key="hint.recovery-no" /></span>
  </div>
  <c:if test="${emeaProjectRecovery.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-recovery.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRecovery.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-recovery.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRecovery.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-recovery.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRecovery.recoveryNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaProjectRecovery.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaProjectRecovery.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${emeaProjectRecovery.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-recovery.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectRecovery.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRecovery.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(emeaProjectRecovery.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${emeaProjectRecovery.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-recovery.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaProjectRecovery.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
