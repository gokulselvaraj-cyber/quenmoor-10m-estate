<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-treaty-search: hull treaty for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Treaty" />
</jsp:include>
<div class="qnm-page qnm-hull-treaty">
  <h1>Hull Treaty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Treaty no</th>
      <th>Hull ref</th>
      <th>Sum insured</th>
      <th>Settlement date</th>
      <th>Peril code</th>
      <th>Port of loading</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullTreatyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.treatyNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(hullTreaty.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(hullTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:if test="${hullTreaty.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-treaty.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullTreaty.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-treaty.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTreaty.sumInsured == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTreaty.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-treaty.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(hullTreaty.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(hullTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(hullTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:if test="${hullTreaty.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-treaty.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullTreaty.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-treaty.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullTreaty.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-treaty.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullTreaty.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-treaty.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullTreaty.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-treaty.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullTreaty.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-treaty.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(hullTreaty.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(hullTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:if test="${hullTreaty.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-treaty.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullTreaty.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-treaty.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTreaty.containerCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullTreaty.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${hullTreaty.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-treaty.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullTreaty.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${hullTreaty.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-treaty.peril-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
