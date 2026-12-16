<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-ledger-detail: hull ledger for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Ledger" />
</jsp:include>
<div class="qnm-page qnm-hull-ledger">
  <h1>Hull Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Hull ref</th>
      <th>Remarks</th>
      <th>Sum insured</th>
      <th>Port of loading</th>
      <th>Net amount</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(hullLedger.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${hullLedger.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-ledger.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(hullLedger.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${hullLedger.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-ledger.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullLedger.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${hullLedger.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-ledger.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${hullLedger.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-ledger.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(hullLedger.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLedger.remarks == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(hullLedger.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLedger.priority == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLedger.ledgerNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLedger.priority == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullLedger.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLedger.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-ledger.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${hullLedger.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-ledger.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullLedger.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
