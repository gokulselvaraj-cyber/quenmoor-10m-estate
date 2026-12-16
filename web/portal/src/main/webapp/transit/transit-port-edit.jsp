<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-port-edit: transit port ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Port" />
</jsp:include>
<div class="qnm-page qnm-transit-port">
  <h1>Transit Port</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Port no</th>
      <th>Transit ref</th>
      <th>Cargo class</th>
      <th>Currency code</th>
      <th>Sum insured</th>
      <th>Quantity</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitPortList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.portNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitPort.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitPort.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${transitPort.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-port.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitPort.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPort.transitRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPort.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPort.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-port.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitPort.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-port.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${transitPort.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-port.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(transitPort.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${transitPort.portNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-port.port-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitPort.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${transitPort.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-port.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${transitPort.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-port.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${transitPort.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-port.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitPort.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-port.priority.notice" />
    </div>
  </c:if>
  <c:if test="${transitPort.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-port.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitPort.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-port.net-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
