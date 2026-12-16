<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-port-search: hull port ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Port" />
</jsp:include>
<div class="qnm-page qnm-hull-port">
  <h1>Hull Port</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Port no</th>
      <th>Hull ref</th>
      <th>Gross amount</th>
      <th>Currency code</th>
      <th>Cargo class</th>
      <th>Priority</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullPortList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.portNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullPort.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${hullPort.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-port.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullPort.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-port.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullPort.priority == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPort.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPort.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-port.priority.notice" />
    </div>
  </c:if>
  <c:if test="${hullPort.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-port.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullPort.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullPort.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullPort.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-port.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullPort.portNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-port.port-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullPort.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-port.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${hullPort.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-port.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullPort.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-port.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullPort.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-port.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullPort.portNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-port.port-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullPort.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-port.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(hullPort.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(hullPort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
