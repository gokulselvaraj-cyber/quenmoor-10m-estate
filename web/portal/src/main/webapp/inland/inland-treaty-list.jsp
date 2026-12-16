<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-treaty-list: inland treaty once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Treaty" />
</jsp:include>
<div class="qnm-page qnm-inland-treaty">
  <h1>Inland Treaty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Treaty no</th>
      <th>Inland ref</th>
      <th>Country code</th>
      <th>Tax amount</th>
      <th>Container count</th>
      <th>Priority</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandTreatyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.treatyNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(inlandTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandTreaty.grossWeightKg == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTreaty.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandTreaty.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-treaty.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(inlandTreaty.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${inlandTreaty.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-treaty.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandTreaty.brokerRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTreaty.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandTreaty.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-treaty.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandTreaty.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-treaty.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandTreaty.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandTreaty.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(inlandTreaty.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${inlandTreaty.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-treaty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandTreaty.reserveAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTreaty.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandTreaty.priority == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTreaty.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandTreaty.treatyNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTreaty.treatyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandTreaty.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-treaty.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandTreaty.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${inlandTreaty.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-treaty.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandTreaty.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-treaty.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandTreaty.countryCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTreaty.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandTreaty.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTreaty.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandTreaty.inlandRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTreaty.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandTreaty.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-treaty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandTreaty.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-treaty.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandTreaty.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandTreaty.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandTreaty.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandTreaty.taxAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTreaty.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandTreaty.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-treaty.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandTreaty.inlandRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTreaty.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandTreaty.treatyNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandTreaty.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-treaty.reserve-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
