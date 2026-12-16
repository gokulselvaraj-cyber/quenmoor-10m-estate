<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-treaty-detail: hull treaty once the treaty year rolls over --%>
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
  <c:choose>
    <c:when test="${hullTreaty.portOfLoading == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTreaty.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-treaty.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${hullTreaty.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-treaty.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(hullTreaty.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${hullTreaty.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTreaty.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-treaty.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTreaty.settlementDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(hullTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:if test="${hullTreaty.treatyNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullTreaty.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullTreaty.perilCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullTreaty.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${hullTreaty.reserveAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullTreaty.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullTreaty.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-treaty.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTreaty.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTreaty.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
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
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullTreaty.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${hullTreaty.perilCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullTreaty.insuredName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullTreaty.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${hullTreaty.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-treaty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullTreaty.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-treaty.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(hullTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:choose>
    <c:when test="${hullTreaty.hullRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullTreaty.containerCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTreaty.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-treaty.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTreaty.approvedFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(hullTreaty.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${hullTreaty.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-treaty.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullTreaty.containerCount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullTreaty.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullTreaty.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-treaty.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullTreaty.treatyNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-treaty.treaty-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
