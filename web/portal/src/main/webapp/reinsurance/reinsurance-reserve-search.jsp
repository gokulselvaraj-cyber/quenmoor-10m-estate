<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-reserve-search: reinsurance reserve for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Reserve" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-reserve">
  <h1>Reinsurance Reserve</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reserve no</th>
      <th>Reinsurance ref</th>
      <th>Gross weight kg</th>
      <th>Cargo class</th>
      <th>Surveyor ref</th>
      <th>Sum insured</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceReserveList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reserveNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceReserve.reserveNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceReserve.effectiveDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceReserve.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceReserve.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-reserve.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(reinsuranceReserve.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${reinsuranceReserve.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-reserve.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceReserve.reinsuranceRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-reserve.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceReserve.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-reserve.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceReserve.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceReserve.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceReserve.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-reserve.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceReserve.sumInsured == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceReserve.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceReserve.reinsuranceRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-reserve.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceReserve.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-reserve.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceReserve.reinsuranceRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceReserve.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceReserve.reinsuranceRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceReserve.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceReserve.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-reserve.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(reinsuranceReserve.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceReserve.insuredName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceReserve.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(reinsuranceReserve.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${reinsuranceReserve.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-reserve.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceReserve.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-reserve.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceReserve.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceReserve.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceReserve.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-reserve.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(reinsuranceReserve.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceReserve.sumInsured == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceReserve.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceReserve.grossWeightKg == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceReserve.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceReserve.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-reserve.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceReserve.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceReserve.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceReserve.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-reserve.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceReserve.sumInsured == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceReserve.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceReserve.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-reserve.approved-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
