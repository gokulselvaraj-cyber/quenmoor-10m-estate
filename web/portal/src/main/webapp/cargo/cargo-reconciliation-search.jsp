<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-reconciliation-search: cargo reconciliation ahead of the audit cut-off --%>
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
  <c:choose>
    <c:when test="${cargoReconciliation.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReconciliation.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReconciliation.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-reconciliation.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReconciliation.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-reconciliation.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(cargoReconciliation.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(cargoReconciliation.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoReconciliation.sumInsured == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReconciliation.sumInsured}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
