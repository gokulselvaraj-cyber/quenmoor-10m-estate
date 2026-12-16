<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-reconciliation-summary: cargo reconciliation when the surveyor report arrives --%>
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
  <c:if test="${cargoReconciliation.reconciliationNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reconciliation.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoReconciliation.sumInsured == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReconciliation.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(cargoReconciliation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="reconciliationNo">Reconciliation no</label>
    <input type="text" id="reconciliationNo" name="reconciliationNo" value="${fn:escapeXml(cargoReconciliation.reconciliationNo)}" />
    <span class="hint"><fmt:message key="hint.reconciliation-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoReconciliation.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${cargoReconciliation.reconciliationNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reconciliation.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-reconciliation.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-reconciliation.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-reconciliation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-reconciliation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(cargoReconciliation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${cargoReconciliation.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-reconciliation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reconciliation.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoReconciliation.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoReconciliation.netAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReconciliation.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReconciliation.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-reconciliation.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reconciliation.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoReconciliation.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(cargoReconciliation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoReconciliation.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(cargoReconciliation.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoReconciliation.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReconciliation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReconciliation.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reconciliation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-reconciliation.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-reconciliation.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoReconciliation.taxAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReconciliation.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReconciliation.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reconciliation.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(cargoReconciliation.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${cargoReconciliation.reconciliationNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reconciliation.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(cargoReconciliation.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoReconciliation.quantity == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReconciliation.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReconciliation.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-reconciliation.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-reconciliation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reconciliation.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoReconciliation.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReconciliation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(cargoReconciliation.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
