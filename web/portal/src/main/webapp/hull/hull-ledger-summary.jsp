<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-ledger-summary: hull ledger ahead of the audit cut-off --%>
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
    <label for="ledgerNo">Ledger no</label>
    <input type="text" id="ledgerNo" name="ledgerNo" value="${fn:escapeXml(hullLedger.ledgerNo)}" />
    <span class="hint"><fmt:message key="hint.ledger-no" /></span>
  </div>
  <c:if test="${hullLedger.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-ledger.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullLedger.ledgerNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ledgerNo">Ledger no</label>
    <input type="text" id="ledgerNo" name="ledgerNo" value="${fn:escapeXml(hullLedger.ledgerNo)}" />
    <span class="hint"><fmt:message key="hint.ledger-no" /></span>
  </div>
  <c:if test="${hullLedger.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-ledger.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLedger.voyageRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullLedger.priority == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullLedger.sumInsured == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLedger.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-ledger.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${hullLedger.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-ledger.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullLedger.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-ledger.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullLedger.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-ledger.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLedger.ledgerNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.ledgerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLedger.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-ledger.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLedger.ledgerNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.ledgerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLedger.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-ledger.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(hullLedger.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${hullLedger.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-ledger.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${hullLedger.ledgerNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullLedger.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-ledger.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullLedger.ledgerNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullLedger.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-ledger.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullLedger.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullLedger.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLedger.ledgerNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.ledgerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullLedger.netAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullLedger.portOfLoading == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLedger.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-ledger.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${hullLedger.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-ledger.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLedger.voyageRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullLedger.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(hullLedger.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${hullLedger.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-ledger.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullLedger.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLedger.lineCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLedger.lineCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
