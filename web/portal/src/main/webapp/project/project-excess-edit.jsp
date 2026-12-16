<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-excess-edit: project excess when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Excess" />
</jsp:include>
<div class="qnm-page qnm-project-excess">
  <h1>Project Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Project ref</th>
      <th>Rate pct</th>
      <th>Approved flag</th>
      <th>Container count</th>
      <th>Reserve amount</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectExcess.lienFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectExcess.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${projectExcess.excessNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectExcess.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-excess.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectExcess.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-excess.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExcess.reserveAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectExcess.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(projectExcess.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectExcess.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${projectExcess.lienFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectExcess.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-excess.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExcess.createdTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectExcess.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-excess.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExcess.excessNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.excessNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
