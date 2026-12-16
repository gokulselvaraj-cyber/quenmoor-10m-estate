<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-retrocession-search: offshore retrocession ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Retrocession" />
</jsp:include>
<div class="qnm-page qnm-offshore-retrocession">
  <h1>Offshore Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Offshore ref</th>
      <th>Lien flag</th>
      <th>Approved flag</th>
      <th>Quantity</th>
      <th>Priority</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreRetrocession.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-retrocession.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRetrocession.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-retrocession.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(offshoreRetrocession.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreRetrocession.priority == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRetrocession.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(offshoreRetrocession.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${offshoreRetrocession.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-retrocession.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreRetrocession.priority == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRetrocession.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreRetrocession.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-retrocession.offshore-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreRetrocession.priority == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRetrocession.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreRetrocession.approvedFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRetrocession.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreRetrocession.settlementDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRetrocession.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreRetrocession.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-retrocession.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(offshoreRetrocession.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${offshoreRetrocession.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-retrocession.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(offshoreRetrocession.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(offshoreRetrocession.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${offshoreRetrocession.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-retrocession.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRetrocession.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-retrocession.offshore-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreRetrocession.settlementDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRetrocession.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreRetrocession.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(offshoreRetrocession.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreRetrocession.lienFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRetrocession.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreRetrocession.lienFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRetrocession.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(offshoreRetrocession.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${offshoreRetrocession.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-retrocession.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRetrocession.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-retrocession.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreRetrocession.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRetrocession.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(offshoreRetrocession.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(offshoreRetrocession.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
