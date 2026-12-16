<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-recovery-search: offshore recovery so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Recovery" />
</jsp:include>
<div class="qnm-page qnm-offshore-recovery">
  <h1>Offshore Recovery</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Recovery no</th>
      <th>Offshore ref</th>
      <th>Settlement date</th>
      <th>Container count</th>
      <th>Approved flag</th>
      <th>Peril code</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreRecoveryList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.recoveryNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${offshoreRecovery.containerCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRecovery.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreRecovery.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:if test="${offshoreRecovery.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-recovery.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreRecovery.settlementDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRecovery.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreRecovery.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-recovery.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRecovery.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-recovery.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRecovery.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-recovery.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreRecovery.quantity == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRecovery.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreRecovery.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-recovery.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRecovery.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-recovery.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreRecovery.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRecovery.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreRecovery.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-recovery.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(offshoreRecovery.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(offshoreRecovery.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreRecovery.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRecovery.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreRecovery.offshoreRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRecovery.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreRecovery.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-recovery.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRecovery.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-recovery.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshoreRecovery.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${offshoreRecovery.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-recovery.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(offshoreRecovery.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${offshoreRecovery.recoveryNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRecovery.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-recovery.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreRecovery.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreRecovery.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${offshoreRecovery.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-recovery.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(offshoreRecovery.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${offshoreRecovery.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-recovery.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreRecovery.settlementDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRecovery.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreRecovery.createdBy == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRecovery.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreRecovery.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-recovery.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(offshoreRecovery.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshoreRecovery.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${offshoreRecovery.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-recovery.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreRecovery.cargoClass == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRecovery.cargoClass}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
