<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-recovery-edit: offshore recovery once the treaty year rolls over --%>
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
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreRecovery.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${offshoreRecovery.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-recovery.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreRecovery.quantity == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRecovery.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(offshoreRecovery.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshoreRecovery.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${offshoreRecovery.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-recovery.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRecovery.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-recovery.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRecovery.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-recovery.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRecovery.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-recovery.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRecovery.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-recovery.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRecovery.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-recovery.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreRecovery.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
