<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-reconciliation-edit: cargo reconciliation when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-cargo-reconciliation">
  <h1>Cargo Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Cargo ref</th>
      <th>Tax amount</th>
      <th>Net amount</th>
      <th>Gross weight kg</th>
      <th>Sum insured</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoReconciliation.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoReconciliation.reconciliationNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReconciliation.reconciliationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoReconciliation.sumInsured == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReconciliation.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReconciliation.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reconciliation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoReconciliation.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReconciliation.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReconciliation.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-reconciliation.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-reconciliation.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(cargoReconciliation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${cargoReconciliation.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reconciliation.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-reconciliation.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoReconciliation.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoReconciliation.reconciliationNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReconciliation.reconciliationNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(cargoReconciliation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${cargoReconciliation.reconciliationNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-reconciliation.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reconciliationNo">Reconciliation no</label>
    <input type="text" id="reconciliationNo" name="reconciliationNo" value="${fn:escapeXml(cargoReconciliation.reconciliationNo)}" />
    <span class="hint"><fmt:message key="hint.reconciliation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoReconciliation.reconciliationNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReconciliation.reconciliationNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
