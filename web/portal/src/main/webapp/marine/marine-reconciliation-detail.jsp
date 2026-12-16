<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-reconciliation-detail: marine reconciliation once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-marine-reconciliation">
  <h1>Marine Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Marine ref</th>
      <th>Line count</th>
      <th>Voyage ref</th>
      <th>Effective date</th>
      <th>Expiry date</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineReconciliation.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-reconciliation.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(marineReconciliation.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${marineReconciliation.reserveAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReconciliation.reconciliationNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineReconciliation.reconciliationNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineReconciliation.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReconciliation.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-reconciliation.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineReconciliation.vesselName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReconciliation.reconciliationNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineReconciliation.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-reconciliation.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(marineReconciliation.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${marineReconciliation.createdTs == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineReconciliation.reserveAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineReconciliation.createdTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReconciliation.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-reconciliation.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineReconciliation.createdTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReconciliation.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-reconciliation.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineReconciliation.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-reconciliation.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineReconciliation.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(marineReconciliation.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${marineReconciliation.cancelledFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineReconciliation.createdTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineReconciliation.marineRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineReconciliation.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineReconciliation.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${marineReconciliation.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-reconciliation.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineReconciliation.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-reconciliation.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineReconciliation.reconciliationNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineReconciliation.createdTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineReconciliation.marineRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineReconciliation.expiryDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.expiryDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
