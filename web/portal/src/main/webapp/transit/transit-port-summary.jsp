<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-port-summary: transit port for sanction screening --%>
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
  <c:if test="${transitPort.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-port.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPort.approvedFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPort.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitPort.transitRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPort.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(transitPort.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${transitPort.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-port.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitPort.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-port.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${transitPort.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-port.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${transitPort.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-port.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPort.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPort.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPort.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-port.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPort.cargoClass == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPort.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPort.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-port.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${transitPort.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-port.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(transitPort.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(transitPort.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitPort.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(transitPort.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPort.priority == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPort.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitPort.currencyCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPort.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPort.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-port.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitPort.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-port.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPort.sumInsured == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPort.sumInsured}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
